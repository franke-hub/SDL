<!-- -------------------------------------------------------------------------
//
//       Copyright (C) 2023-2026 Frank Eskesen.
//
//       This file is free content, distributed under cc by-sa version 4.0
//       with attribution required.
//       (See accompanying file LICENSE.BY_SA-4.0 or the original contained
//       within https://creativecommons.org/licenses/by-sa/4.0/us/legalcode)
//
// SPDX-License-Identifier: CC-BY-SA-4.0
//----------------------------------------------------------------------------
//
// Title-
//       ~/COMMIT.md
//
// Purpose-
//       Contains brief descriptions of project commits.
//
// Last change date-
//       2026/12/18
//
//------------------------------------------------------------------------ -->
<!-- --------------------------------------------------------------------- -->

Copyright (C) 2023-2026 Frank Eskesen.

This file is free content, distributed under cc by-sa version 4.0
with attribution required.
(See accompanying file LICENSE.BY_SA-4.0 or the original contained
within https://creativecommons.org/licenses/by-sa/4.0/us/legalcode)

Minor changes are generally not documented here.
This distribution is maintained using git, which records every change.
The gitk viewer provides a line by line change view.

----

Commits are now sorted in date order rather than reverse date order.
(Oldest first, newest last)

----

<!-- --------------------------------------------------------------------- -->
### [The most recent change](#last-change)

### 01/23/2023 maint commit
Distribution test: ~/src/java/Webapp/*

### 02/01/2023 maint commit
Distribution test: ~/src/java/Webapp/*

### 02/01/2023 trunk commit
Branch trunk merged with maint.

Includes updated java golfer files and miscellaneous copyright updates,
correcting either typos, formatting, or missing information.

### 05/19/2023 maint commit
Distribution test: Moved prerequisite build programs to ~/src/cpp/sys/.

### 05/25/2023 maint commit
(A synchronization commit with debugging hooks left in the code.
Most of these hooks need to be removed before a trunk commit.)

Issue #2 has been corrected, but dispatch\::Task\::~Task still has issues.
The FC_UNDEF wait request doesn't complete, so the destructor doesn't complete
and the Client and Server destructors don't complete. (Client and Server
objects contain dispatch\::Task objects.)

Isolating the the problem to the dispatch\::Task destructor proved exceedingly
difficult and compounded by the FC_UNDEF wait request (lack of) completion
issue. Minor ancillary code base modifications were made while waiting for
some flash of inspiration for ways to debug the problem.

This commit synchronizes the local and remote maint branch. This makes it
easier to focus on the FC_UNDEF processing issue.

### 07/16/2023 maint/trunk commit
(Primarily a documentation release.)

On Windows/Cygwin, when running certain DEV library stress tests the Windows
resource manager shows continual but small virtual storage growth, which
could/should indicate a memory leak.
The equivalent Linux top command does not show any storage growth.
Storage allocation and release trace hooks were added, but the memory leak
is yet to be found.

### 07/24/2023 maint commit
(Primarily a documentation test release.)

This is a preliminary documentation release needed to verify that all the
updated documentation is actually provided and not, for example, hidden by
.gitignore.

The public domain license was changed from the "un-license" to the
Creative Commons CC0 public domain license.
This seems to be more worldwide in scope.

It does have a trade mark and patent restriction clause that might give
pause to copiers, but the README.md "Copying" section essentially asserts
that trade mark or patent restrictions do not and will not apply.

### 07/28/2023 trunk/maint commit
Fixed documentation problems, primarily with regard to using characters
"<" and ">".

### 07/30/2023 trunk/maint commit
Promoted Ioda from dev library into pub library.

### 08/05/2023 maint commit
Created configure/build Makefiles and fixed most compile problems found in full
recompile. (~/src/cpp/Clone/FSlist.cpp temporarily deprecated.)

### 08/06/2023 maint commit
Removed links that cannot be resolved in the distributed content, retaining
the associated "how to obtain it" information.

### 08/07/2023 maint/trunk commit
Fixed problems found in full recompile on Ubuntu test build machine running
GCC 11.4.0 and ImageMagick-6. With ImageMagick-6, src/cpp/NN2 does not
compile, so we changed its Makefile.BSD to reflect that fact but *ONLY*
on that build machine.
(Cygwin and Fedora's ImageMagick is version 7.)
Fixed ~/src/cpp/Clone/FSlist.cpp, so it's no longer deprecated.

### 08/23/2023 maint/trunk commit
Make now also controls Python installation.
Python 3.8 implemented PEP 517 and 518, changing the install mechanism.
This updated mechanism is now used.

PyQt5, which is required by the Golf program, is not installed by default.
PyQt5 requires qt5, which installs separately.

The stdio (Python C extention) installs using setuptools.
The local Python library currently installs using sudo to install a link to
the library subdirectory.

### 09/22/2023 maint/trunk commit
- XCB editor (~/src/cpp/Edit/Xcb)
  - New feature: If not an editor command, run as a system command and display
output in a new pseudo file.
  - New features: 'help' command and 'set help' command.
  - New features: Added common ctrl- keys: ctrl-S, ctrl-Q, ctrl-Y, and ctrl-Z.
  - Added 'TIO' misspelling of 'TOP' command.
- List.h (~/src/cpp/inc/pub/List.h, ~/src/cpp/inc/pub/bits/List.h
  - Fixed SHSL_list iterator. It shouldn't be destructive.
  - Added '= delete' constructors and assignment operators. Since all lists use
link references rather than copies, none of the list objects can be copied.
List objects can be moved, but that functionality isn't needed (yet.)
- src/cpp/RFC: RFC7541.*
  - Huffman decoding and encoding are fully operational. (Timing tests and
production tests have not been run.)
  - HPACK compression has a preliminary interface defined. The interface
implementation is scaffolded and compile tested. There's a lot left to do.
- src/cpp/RFC: other content, not ready for distribution.
  - README.md: Documents the RFC7541 implementation process. At this point
it's poorly written and contains a lot of muddled thinking. Once the writing
is satisfactory it can be added with muddled thinking included.
  - RFC7540.h/cpp: A placeholder for HTTP/2 functionality. It's currently only
scaffolding and might not ever be used.

### 10/13/2023 maint/trunk commit
- XCB editor (~/src/cpp/Edit/Xcb)
  - New feature: ctrl-F9 copies current line to history line. (F9 without ctrl
copies the filename to the history line.)
- src/cpp/RFC: RFC7541.*
  - Almost all functions fully operational. (Pack\::resize does not yet transfer
the resize request via an Ioda Writer/Reader.)
  - Added Ioda\::dump function. It displays the entire Ioda buffer sequence.

### 11/16/2023 maint (test)
- Documentation update test (Verify .md files on github.)
- Removed Debug\::errorp method. (Moved to ~/src/cpp/lib/pub/Fileman.cpp)

### 12/03/2023 maint
- Added "make update" feature.
  - File ~/bat/sys/_want.version contains a list of desired versions
  - Various libraries and components contain _have.version version files
  - We update the _want.version file when a recompile is needed even when
include dependencies are met.
  - Make update recompiles the updated components.
- Doxygen now built from ~/doc/obj/Doxygen
  - This is the only documentation for the COM, DEV, GUI, and OBJ libraries
  - Only the PUB library has any Doxygen markup, and that is minimal.
Githup markup documentation in progress for the PUB library.

<!-- --------------------------------------------------------------------- -->
### 03/01/2024 maint
Note: This is a test commit.

- Updated makefiles
  - C++ libraries now use the same object files, building static libraries in
~/obj/cpp/lib/static and shared libraries in ~/obj/cpp/lib/shared/.
  - Use "@rm -f ..." instead of "-@rm ... >/dev/null 2>/dev/null" (Even
updating the now unsupported Windows makefiles.)
  - Empty last makefile lines have been removed.
  - The python library is now built using standard python mechanisms rather
than creating a link to the library source.

### 03/02/2024 maint/trunk
- Fixed one minor problem in Makefile (Remove operations are not displayed.)

The C++ library build has been modified so that the shared and static libraries
use the same set of object files.
The static libraries are copied to ~/obj/cpp/lib/static/.
The shared libraries are copied to ~/obj/cpp/lib/shared/.

When building, your L link that points to the library should point to the
static or shared library.

To use the C++ shared library:
Your "L" library link should link to ~/.local/lib/sdlc++ (which is a link to
~/obj/cpp/lib/shared created during shared library installation.)

On Cygwin, add ~/.local/lib/sdlc++ to your PATH
On Linux,  add ~/.local/lib/sdlc++ to your LD_LIBRARY_PATH

To use the C++ static library:
Your "L" (library link) should link to either ~/obj/cpp/L, ~/obj/cpp/lib/L,
or ~/obj/cpp/lib/static/. It SHOULD NOT link to ~/obj/cpp/lib, which contains
both the static and (incomplete) shared library objects.

### 03/05/2024 maint
- Partially updated Debug.h documentation, correcting links and missing
information.
- Removed pub\::Debug\::clr_head and changed pub\::Debug\::set_head to set
complete heading rather than set heading bit.
- Fixed ~/src/cpp/lib/dev/Test/T_Stream.hpp, adding a short delay to allow
threads to complete. (Otherwise Stream object count error could occur.)
- Fixed ~/src/cpp/lib/dev/Test/script/regression.d/.prereq.sh and
~/src/cpp/lib/pub/Test/script/regression.d/.prereq.sh, making ~/obj/cpp/lib
rather than just the associated library.
- Fixed static library build, removing include of dependent libraries. This
was just wasted filler.
- Corrected some static library build dependencies.

### 03/26/2024 maint
Existing known anomalies:
- Running make compile, ~/obj/cpp/Stock once attempted to link before the
object files were compiled. (Not reproducible.)
- ~/obj/cpp/HTTP/SampleSSL loops. (Not diagnosed.)

Changes:
- The C++ library build has been restructured.
  - Static libraries are built in ~/obj/cpp/lib/static
  - Shared libraries are built in ~/obj/cpp/lib/shared
  - In CYGWIN, the shared libraries are DLLs rather than unix libraries
- Documentation has been updated. This work is incomplete.
- ~/bat/.home contains recommended bash initialization scripts.

The C++ library build needs more testing, especially in regard to dependency
resolution.
Perhaps the ${module} variable can be used to make the Makefile.BSD more
common.

### 03/27/2024 maint
- The ~/obj/cpp/NN2 make process now writes an error message (but completes
normally) if ImageMagick-7 is not installed. User modification of the makefile
is not required.

### 04/02/2024 maint/trunk
Library restructure stable and ready for trunk merge.

Updated editxcb, restructuring and adding function.
See: [.README](src/cpp/Edit/Xcb/.README)

### 05/11/2024 maint
The ncurses and xcb editors are now nominally operational.

Too much is working not to share this version, but too much is not working
well enough for this to be a trunk commit.

The xcb editor has been refactored so that almost all functionality is
shared with the ncurses editor.

The EdInps and EdOuts modules are not shared. They provide the input and
output function for each of the editors.

The ncurses editor is compiled with `CDEFS  += -DUSE_NCURSES_VERSION` added
to the makefile.
This is only used in one place: In Edit.cpp function main(), the `opt_bg`
option is ignored in the ncurses version.
The curses editor always runs in the main thread.

What's not working:

- UTF-8 support.

When running an xterm a Fedora machine (locally or remotely,) a UTF-8
character sequence isn't recognized as UTF at all.
The easiest way to explain the result is that it's not usable.
You get jibberish on lines and the next line's display can be corrupted.
This certainly has to be fixed.

On Cygwin, UTF-8 sequences are displayed correctly, even including combined
character sequences.
Unfortunately, code that we rely on to position the cursor doesn't recognize
these sequences.
Since our cursor is mis-positioned at every point on the line after a
combined sequence, editing becomes problematic.

Neither the xcb editor nor the pub library handle combined characters, so
at least they agree on character positioning and editing works.
However, they both need to be fixed to handle these combined characters.
This looks like a difficult job.

- Cursor support

The ncurses editor currently lets ncurses take care of cursor positioning,
so the cursors look different.
We'll probably need to turn off ncurses cursor positioning and just use the
hide and show_cursor methods.
This should be but hasn't been relatively easy.

- Mouse cursor hiding

The xcb editor appears to have regressed. Hiding no longer works.
The ncurses editor doesn't have this function.

### 06/07/2024 maint
Updated ~/src/cpp/lib/pub/Utf.cpp and ~/src/cpp/inc/pub/Utf.h.
Added ~/src/cpp/lib/pub/Test/Test_utf.cpp and ~/src/cpp/inc/pub/bits/Utf.i.

The Utf.h updates use user allocated buffers for encoding and decoding rather
than the current automatically allocated buffers.
Test_utf.cpp partially tests the encoding and decoding portions of the
newly implemented code.

~/src/cpp/Edit/Xcb/EdOuts.cpp tested the new implementation in production
code. (The testing code was included but not activated in this commit.)

### 06/21/2024 maint
Completely tested all portions of all the utf*_decoder and utf*_encoder
implementations.

Fixed a minor library makefile glitch: Each library also had a build
dependency on its Test subdirectory, causing unnessary make operations
when that subdirectory changed.

#### NOT DONE
~/src/cpp/Edit/Xcb/* and ~/src/cpp/Edit/Term/* modules need to use the updated
decoders and encoders.

This has no visible effect for Xcb/Editor modules but does require changes.
This editor does not support Utf combining characters.
It writes them as separate characters.

The (ncurses based) Term/Editor output already combined Utf combining
characters, but did not properly position the cursor.
Since the cursor wasn't accurate for combining characters, as a safety measure
we partially disabled Utf support.
Files containing non-ASCII Unicode characters were marked as damaged so they
could not be overwritten by the editor.

### 07/25/2024 maint
Revised utf*_decoder and utf*_encoder interfaces so that the current
column always matches the column as set by set_column().
This is a cleaner and more logical interface.

Since method decode() updates the offset and column number,
buffer[offset] applies to the column number of the next codepoint.
Method set_column() updates both the column and offset fields.
With this change buffer[offset] is the first character of a column, not
one past that character.

The editor modules have not been updated yet.
They (still) do not use the updated decoders and encoders.

### 08/14/2024 maint
Removed utf*_decoder set_offset and added set_cpoint method.
This removes the need for OFFSET_COLUMN, and is a cleaner and more logical
interface.

The editor modules have been updated to use the updated decoders and encoders.
These modules are now in beta test mode.
A complete function test is still required.

### 08/23/2024 maint
The combined editor is now in production test, with no known new errors.
Known error: include command after a line with a null terminator does not
build the undo/redo object correctly.

Added fixes: src/cpp/Edit/Xcb, src/cpp/Edit/Term

Renamed ~/src/cpp/Edit/Xcb/editxcb to xcbedit and
~/src/cpp/Edit/Term/editerm to xtmedit.
This also required changes to some scripts in ~/bat/.

Removed obsolete Utf objects.
Moved ~/src/cpp/inc/pub/Utf.i to ~/src/cpp/inc/pub/bits/Utf.i.
Moved ~/src/cpp/inc/pub/bits/Utf_types.i to ~/src/cpp/inc/pub/Utf.i.
~/pub/Utf.i is now the include used to define the Utf.h types in the
application's namespace.

### 08/27/2024 maint
The combined editor is now in production test, with no known new errors.

We spent a lot of time trying to implement common REDO functions in
EdRedo.hpp. This was wasted effort: callers still needed to test whether
or not an insert after a line with a binary delimiter occurred and handle it
differently in each case.

The include command (in EdBifs.cpp) was too difficult to fix. Rather than
botching the file when including a file after a binary line, now it's simply
disallowed. The line insert command (Alt-I) can be used to repair the
null-delimited binary line, then a file insert after it works properly.

Object counter tests were added to detect memory leaks. So far, so good.

We'll use the updated editor to restructure it. Redo, line, and message
functions shouldn't be in EdFile. While this restructure isn't strictly
necessary, it will be a good production test.
The Utf documentation has been in progress for a while. This and a full
editor function test need to be completed before a trunk release.

### 09/11/2024 preview
The combined editors (xcbedit and xtmedit) are now ready.

The Utf.h documentation is ready for github markdown verification.

The documentation updates and most of the code changes in this commit are
interrelated. The Symbol type was particularly helpful in simplifying the
documentation while also clarifying the interface definitions.

### 09/12/2024 trunk
Merged maint/preview into trunk.

### 09/18/2024 trunk
Removed boost\::core\::demangle.hpp dependency.

### 10/05/2024 maint/trunk
Added auto-recompile trigger for dev and pub libraries to account for a
pub\::Object\::~Object linkage change.

Restructured ~/src/cpp/Brian/.
- Updated the Command and Service objects.
- Added USE_STATIC environmental control to select whether to build a STATIC
or a SHARED (dynamic) library.

Regardless of whether static or shared library linkage is chosen, simply
adding an object module containing a static Command or Service object
automatically adds that Command or Service to its map.

### 10/22/2024 maint
~/src/cpp/Brian updated.
- Synchronized Brian/Console and ~/lib/cpp/pub/Console
   ~/lib/cpp/pub/Console decodes escape sequences, but doesn't do anything with
them.
- Added some type include files that might be useful. They might also be
discarded. (They bring some std and pub library includes into the current
namespace.)
- src/cpp/HTTP/* moved to src/cpp/HTTP/openssl
- src/cpp/HTTP/socket added
  - It contains an *extremely simple* HTTP server and a Curl-based HTTP client.
(This is something simple to use as a starting point for an HttpServer in
Brian.)
- The dispatch Wait object now returns the post code. Object destructors
were moved after the constructors and deleted assignment operators.

### 10/24/2024 maint
Cygwin on Windows 11 can sometimes modify a symbolic link so that it links
before the origin, e.g. "/../../var" becomes "/var" . This is actually what
Cygwin and Linux do natively, so ~/src/cpp/lib/pub/Fileman.cpp filename
resolver needs to accept this rather than reject it. This commit corrects it
along with the associated regression test.

### 11/25/2024 maint (With extensive diagnostics)
Looking at a Brian termination problem. Sometimes it completes and sometimes
it doesn't.
When it doesn't complete pub\::Console appears to be in some sort
of loop.
(The loop is known, but exactly what's looping hasn't been determined yet.)

### 12/06/2024 maint (With extensive diagnostics, commented out)
The Brian termination problem hasn't been debugged.

Extensive diagnostics remain in the code, commented out so they don't affect
regression test output. (This applies to both the dev and the pub libraries.)

### 12/11/2024 maint
The 12/06/2024 maint comments still apply.

Added common inline conversion routines to ~/src/cpp/inc/pub/utility.i.

### 12/20/2024 maint/trunk
The Brian termination problem is Cygwin-only. It does not occur on Linux.
The diagnostics associated with this have been removed from the code and,
since it doesn't occur on Linux, we are leaving this as-is.

Additional Cygwin diagnostic information:
When running Brian under gdb and issuing two curl operations, a SEGFAULT
occurs with a garbage stack. The SEGFAULT does not appear unless running
under gdb.
Brian usually hangs waiting for a join to complete, even though the waiting
thread exited after the join request was made.

This commit prepares the trunk commit. If no problems are found, the maint
branch will be merged and the trunk committed.

### 12/24/2024 maint/trunk
Lots of physical changes but no logical changes.

All "include <assert.h>" statements changed to "include <cassert>".
All "include <ctype.h>" statements changed to "include <cctype>".
All "include <errno.h>" statements changed to "include <cerror>".
All "include <limits.h>" statements changed to "include <climits>".
and so on, in *all* files for all applicable include files.

The "~/obj/cpp/lib/pub/Test/regression" and "~/obj/cpp/lib/dev/Test/regression"
tests were successfully run, all cpp source files were compiled (including
files that aren't distributed,) and all object files were verified that they
ran, but not that they actually did anything useful since input files were
missing.

(We should, but don't, have regression scripts in all the object files.)

<!-- --------------------------------------------------------------------- -->
### 01/21/2025 maint
~/src/cpp/inc/pub/Signals.h was restructured to aid in debugging.

The test build machine fails to run ~/src/cpp/Brian, getting an exception
because of a string constructed from nullptr. This error does not occur in
other environments.

Debugging this problem hasn't been possible. It appears to be occuring during
startup complete Signal handling, but the event handler doesn't appear to be
invoked. The Signals restructuring requires all Events to be derived from a
new Signals\::Event struct which is basically just a tag. Event handlers now
need to dynamically cast the provided basic Event type into the expected
derived type rather than simply rely on template type matching.

All current Signals usage has been revised to use the changed interface.
This updated interface should allow additional debugging code to be added more
easily.

Brian modules now also test for failure to delete shared_ptr objects.
Interestingly, adding debugging statements seems to affect whether or not the
shared_ptr's are left in limbo.

### 01/31/2025 maint
This commit was contains a back port of fixes so that it uses a host address
as specified in /etc/hosts, if one is present.

(Multiple local commits are included. It wasn't fixed exactly right the first
time.)

### 02/21/2025 maint/trunk
Fix: ~/bat/dnf.status updated for new interface.

~/src/cpp/Clone rdclient/rdserver testing was delayed due to travel plans, a
week-long illness, and a misconfiguration of the build test machine's
firewall. (TCP and UDP ports 1024-65535 were not enabled.)

These programs did not operate correctly on Cygwin since a change to
VirtualBox's virtual adapter code resulted in the virtual adapter's selection
as the host address. Since this address is unknown in the local lan, other
machines on the lan were unable to connect to it. Since programs in the
~/src/cpp/Clone subdirectory are based on the COM library, fixes to adjust to
the new VirtualBox adapter code needed to be back-ported.

### 03/01/2025 maint/trunk
Brian regression operational. Tweaking ~/src/cpp/lib/pub/Console.cpp was
required.

### 03/04/2025 maint/trunk
~/src/cpp/Edit/Term editor operational in all environments.

The actual problem was in ~/src/cpp/inc/com/Makefile.BSD, which caused the
ncurses library to be used instead of ncursesw.

### 04/02/2025 maint/trunk
Modified:
- ~/src/cpp/lib/pub/Clock.cpp and ~/src/cpp/inc/pub/Clock.h
  - (No significant changes. Added comments but no algorithmic changes.)

- ~/src/cpp/lib/pub/Test/Makefile.BSD
  - Changed default test object to build or test TestTime
  - Removed some meaningless comments

- ~/src/cpp/lib/pub/Test/script/regression.d/test_base.sh
  - Added regression test: TestTime

Added:
- ~/src/cpp/inc/pub/Calendar.h   (The Calendar interface)
- ~/src/cpp/inc/pub/Julian.h     (The Julian interface)
- ~/src/cpp/lib/pub/Calendar.cpp (Most of the Calendar.h implementation)
- ~/src/cpp/lib/pub/Cal400.cpp   (Calendar\::day2ymd table implementation)
- ~/src/cpp/lib/pub/Julian.cpp   (Julian.h implementation)
- ~/src/cpp/lib/pub/Test/.H      (A link ~/src/cpp/inc/pub)
- ~/src/cpp/lib/pub/Test/TestTime.cpp (The Calendar, Clock and Julian
regression test)

The Calendar and Julian modules are loosely based on the COM library versions.
(This is part of the work needed to convert ~/src/cpp/Clone to the PUB
library.)

This is likely to be the last change to the SDL project for quite a while as
focus shifts to a new project that documents algorithms.

There is, however, some known work left to do in the SDL project:
- Convert ~/src/cpp/Clone to use the PUB library rather than the COM library.
- One algorithm (yet to be documented) does not have a PUB library reference
implementation.

### 2025/04/24 maint/trunk (edited)
Added:
- ~/bat/restore
Similar to ~/bat/backup, but using rsync fetch rather than store.

Modified:
- ~/doc
Added description of an obscure problem along with its solution.
Other sections were rewritten for clarity.

- ~/src/cpp/Edit/Xcb/.README, ~/src/cpp/Edit/Term/.README
Reformatted .README information for clarity.

- ~/bat/editgpg, ~/bat/fromgpg, ~/bat/intogpg, and ~/bat/viewgpg

These scripts now allow selection of the public key to be used for encryption.
(The key to be used is specified in your "~/.gnupg/gpg.conf" file.)
- Modify the file specifying:
  - "default-recipient-self"
  - "default-key=" (the ID or fingerprint the public key you want to use for
encryption.)

***MAKE SURE*** that you specify an ID of a key that you can decrypt, i.e. the
ID of a key that's on your secret key list.

### 2025/04/25 trunk/maint
Commits are now sorted in date order rather than reverse date order.

Removed unnecessary error checking in the Select\::~Select (destructor) method
implemented in ~/src/cpp/lib/pub/Select.cpp.
Now that Sockets don't reference Select objects, it's not an issue whether or
not Socket objects appear in a Select object's database.

### 2025/05/03 trunk/maint
This commit is "much ado about nothing."

I'm having trouble getting a Windows share working. As part of my attempted
repair, I removed and restored the share. Well, not such a good idea.

Among other things, the share contains the SDL repository. Windows thought it
would be a good idea to reset all the Cygwin settings to the default, which
made all the files executable. GIT thought those files whose permissions had
changed were modifiable, so I had a boatload of file mode restorations to do.
Too many to do by hand.

So I heavily modified ~/src/cpp/Fileman/Scanner.cpp, which I use to verify
the distribution (when I run it.) As part of the change I also modified the
SA30 and SA40 copyright, removing a gratuitous comma. The html copyright
format was changed to have leading '//' in each line.

But the big problem was determining whether or not a file should have execute
permissions. The huristic chosen was to check whether or not a file began with
a "#!" heading. If so, it was an executable script. If not it was a plain
file. This was mostly OK, but some files had the "#!" heading and weren't
really meant to be called directly: They were sourced bash scripts or imported
python files. Now that the headers have been corrected, automatic permission
setting is just a matter of running the scanner program (in ~/obj/cpp/Fileman)

I have two updates in progress that are not ready to go yet. At least they
can be worked on without a zillion other updates pending.

So, lots of updates are included but there's not a lot of real changes.
- ~/src/cpp/Fileman/Scanner.cpp is a real change. These options are now
completely independent:
  - copyright verification (including last change date)
  - file permission mode checking using '#!' header for scripts
  - unix file format checking (including trailing blanks in lines)
- SA30 and SA40 copyrights removed an unneeded comma, and are now more
consistent with other copyright formats.
- Script v. source file is determined by '#!' beginning the data.
- ~/src/cpp/lib/pub/Fileman was updated to make its error messages more
consistent with other such messages in the library.

### 2025/05/06 trunk/maint
- ~/src/cpp/Edit/Xcb/EdInps.*, ~/src/cpp/Edit/Term/EdInps.*:
Fixed an annoying Editor interaction between backspace and F10, F11, and F12.
- ~/src/cpp/inc/pub/List.h: Moved internal documentation out of List module.
Added some error checking for "should not occur" conditions.
- ~/src/cpp/Fileman/Scanner.cpp: Added some file types to the list of binary
types.
- Exposed some methods that were accidently hidden. These errors were
detected by gcc version 15.1.1.

### 2025/05/17 trunk/maint
The appropriate SPDX-License-Identifier was added to each copyright header.

~/src/cpp/Fileman/Scanner.cpp automated this task.

A simple check was added to pub\::List\::insert to detect inverted after and
link parameters.

### 2025/08/16 trunk/maint
- ~/bat/make-temp, ~/bat/*gpg:
Now save stderr output in a /tmp file for use in case there's an error.
Script make-temp creates the temporary file name.
(The /tmp file is removed before the script exits.)
- ~/src/cpp/Edit/Xcb/EdFile.cpp:
Did not handle no-delimiter line properly. This caused an error message when
writing files with no final '\n' delimiter even though the file was written
without error.
- ~/src/cpp/Edit/Xcb, ~/src/cpp/Edit/Temp:
This is only a small structure change. No function was added or removed.
- ~/src/cpp/EiDB/data:
A (737M) data source file was recovered from an old CD. Since it's so large,
the change only documents that the file is available upon request.

### 2025/08/26 trunk/maint
- ~/src/cpp/Fileman/Scanner.cpp moved to ~/src/cpp/Scanner
- ~/src/cpp/Scanner/Scanner.cpp verifies data presence
And also does not rely on $HOME to find the ~/.headings subdirectory.
- ~/src/cpp/Makefile.BSD
Now includes ~/src/cpp/Scanner in the list of compile test subdirectories.

### 2025/08/31 trunk/maint
- Updated/Added copyright statements.
- Removed files that shouldn't have been distributed.
- ~/src/cpp/Scanner/Scanner.cpp
  - `Always counts files without copyright statements.
  - If --verbose > 1 displays files without copyright statements.

### 2025/09/09 maint
- Fixed ~/src/cpp/lib/pub/Tokenizer
  - Multiple delimiters weren't handled properly.
- Updated ~/src/cpp/lib/pub/Test/TestMisc.cpp
  - Added additional Tokenizer tests.
- Fixed ~/src/cpp/Edit/EdMark.cpp (method format)
  - Now treats quotes as normal characters

### 2025/09/15 maint
### 2025/09/16 trunk
- Removed obsolete ifmacro.h (no replacement)
  - Using "if( HCDM ) {...}" instead of "IFHCDM(...)"
- Replaced obsolete ~/src/cpp/inc/pub/Fileman.h with Data.h
  - Note: while ~/src/cpp/lib/pub/Fileman.cpp is removed,
~/src/cpp/Fileman.cpp (now using pub/Data.h) remains for fileman command.

### 2025/10/09
This commit contains work in progress.

- The work on ~/src/cpp/inc/List.h and its documentation is incomplete.
- List's bubble sorting has been changed to the merge algorithm.
The algorithm features avoidance of link removal/insertion operations when the
next merge item to be inserted is from the same split chain.
  - A new list type, DHDL_sort, implements the sort method. DHDL_list\::sort.
(Implementation went through multiple iterations.)
  - The DHDL_sort link uses a virtual operator<() to define how to sort.
(We'd like to move that function to the DHDL_sort list to reduce storage use.
One VTAB for the List is less storage than one in each Link. This has been
more difficult to implement than imagined.)
  - We removed ~/src/cpp/inc/pub/bits/Link.h include <pub/utility.h>. Some
source files accidentally depended on this.

Added files:
- ~/doc/cpp/pub_list-DHDL.md, ~/doc/cpp/pub_list-DHDL_iter.md: Preliminary
DHDL_list documentation.
- ~/doc/cpp/pub_list-DHSL.md, ~/doc/cpp/pub_list-DHSL_iter.md: Preliminary
DHSL_list documentation.
- ~/doc/cpp/pub_list-SHSL.md, ~/doc/cpp/pub_list-SHSL_iter.md: Preliminary
SHSL_list documentation.
- ~/doc/cpp/pub_list-SORT.md, ~/doc/cpp/pub_list-SORT_iter.md: Preliminary
DHDL_sort documentation.

Changed files:
- ~/doc/cpp/List.md: Updated references to added files.
- ~/doc/cpp/pub_list-AI.md, ~/doc/cpp/pub_list-AI_iter.md: Improved references.
- ~/src/cpp/inc/pub/List.h, ~/src/cpp/inc/pub/bits/List.h,
- ~/src/cpp/lib/pub/List.cpp: Added implementation iterations of DHDL_sort;
Moved some AI_list method implementations into List.cpp.

All pub library includes `#include <pub/List.h>` changed to
`#include "pub/List.h"` so they would be recompiled whenever `pub/List.h` or
`pub/bits/List.h` changed.

### 2025/11/05 maint/trunk
- ~/src/cpp/inc/pub/Latch.h:<br/>
Removed struct TestLatch; struct Latch includes checks that were in TestLatch.
- ~/src/cpp/lib/pub/Debug.cpp:<br/>
Prints error message rather than throwing an exception in set_file_mode when
invoked after the file has been opened.
- ~/src/cpp/inc/pub/Latch.h, \~/src/cpp/lib/pub/Latch.cpp:<br/>
May be compiled with or without inlining.
It's normally distributed inline but can be compiled without inlining when
debugging.
- ~/src/cpp/inc/pub/Thread.h, \~/src/cpp/lib/pub/Thread.cpp:<br/>
  - Added inline/outline tlss constructor/destructor.
  - Removed some debugging code. Revised other debugging code making it
conditionally compiled when testing.
- ~/src/cpp/lib/\*/Makefile.BSD:<br/>
Make clean for each library now also removes the associated
~/obj/cpp/lib/shared and \~/obj/cpp/lib/static library objects.
- ~/src/.licenses/LICENSE.BY_SA-4.0 and \~/src/.licenses/LICENSE.ZERO:<br/>
Converted from html to plain text versions.
- ~/src/.licenses/.LICENSE:<br/>
Corrected MIT license link.
- ~/src/.licenses/LICENSE.MIT-0: (Added)
- ~/src/.licenses/LICENSE.MIT:<br/>
Corrected license link.
- ~/src/.headings/\*.MIT and \~/src/.headings/\*.MIT-0:<br/>
Corrected license link.
- ~/doc/cpp/REFERENCE.md, \~/doc/cpp/Latch.md, \~/doc/cpp/pub_latch-*.md:<br/>
Added Latch documentation.
- [~/doc/gitignore.md:](./doc/gitignore.md)<br/>
Added: Contains commonly used .gitigore declarations.
(The above link is the only document link to this file.)

#### 2025/11/05 TODO:
- Existing code with MIT licenses need to be updated.

### 2025/11/12 maint/trunk
- All .gitcommit files converted from MIT to MIT-0 copyright.
- All .html files with GPL or MIT copyright converted to SA40 copyright.
- Code files with SA40 copyright converted into GPL copyright.
- Files with MIT or MIT-0 licenses corrected reference URL<br/>
https://opensource.org/license/mit or https://opensource.org/license/mit-0, not</br>
https://opensource.org/licenses/MIT or https://opensource.org/licenses/MIT-0, or</br>
https://opensourse.org/license/mit or https://opensourse.org/licenses/mit-0

### 2025/11/13 maint/trunk
Updated ~/src/cpp/Scanner/Scanner.cpp
- Now has a list of remove/revise files<br/>
Added subdirectories .remove.d and .revise.d which contain correpondingly
named remove and replace files.
- The "--multi" option is now numeric.
A value less than zero exits if certain errors occur.
These correctable errors occur when scanning object subdirectories.

### 2025/11/24 maint/trunk
- Corrected links: ~/obj/cpp/Scanner .remove.d and .revise.d
- Updated ~/bat/.tweaks: when invoking a Linux machine from a CYGWIN machine,
the "linux" colorset is used.
- Updated ~/src/cpp/lib/pub/Dictionary.cpp and ~/src/cpp/inc/pub/Dictionary.h:
Automatically loads standard dictionaries and (some) user dictionaries.
- Updated ~/src/cpp/lib/pub/Data.cpp and ~/src/cpp/inc/pub/Data.h:
Added method get_extension.
- Updated ~/src/cpp/Util/worder.cpp to use <pub/Dictionary.h><br/>
(~/src/cpp/Util/worder.hpp was an early implementation of Dictionary.)
- Added compile tests for all library Test subdirectories<br/>
(~/src/cpp/lib/obj/Test/Thing.cpp failed the compile test
using GCC version 15.)
- Updated ~/src/cpp/lib/obj/Test/Thing.cpp for gcc version 15<br/>
Added _GLIBCXX_* modifiers copied from c++/new.

### 2026/01/08 maint/trunk
- ~/src/cpp/Scanner/Scanner.cpp: Added additional binary file types
- Fixed Xcb/Term Editor problem: Possible incorrect locate column in UTF8 files
  - ~/src/cpp/inc/pub/Utf.h: Define utf8_decoder\::set_buffer_offset
  - ~/src/cpp/lib/pub/Utf.cpp: Implement utf8_decoder\::set_buffer_offset
  - ~/src/cpp/lib/pub/Test/Test_utf.cpp: Test utf8_decoder\::set_buffer_offset
  - ~/src/cpp/Edit/Xcb/Editor.cpp: Use utf8_decoder\::set_buffer_offset

### 2026/01/21 maint
- Fixed misspelled "argruments" to "arguments" in comments
  - There were quite a few of these.
- ~/src/cpp/inc/pub/Object.h:
  - Global comparison operators now use *const* parameter references.
- ~/src/cpp/inc/pub/Semaphore.h:
  - Added debug() method, implemented in ~/src/cpp/lib/pub/Semaphore.cpp
- ~/src/cpp/inc/pub/utility.i: Added v2s method void* to string conversion
- ~/src/cpp/lib/pub/Test/Test_thr.cpp: Added --trace option
- Fixed bug in ~/src/cpp/lib/pub/Thread.cpp<br>
Under unusual multithreading conditions, method start() could access deleted
storage.
  - ~/src/cpp/lib/pub/Thread.cpp: Added additional synchronization logic
    - Added lots of internal trace event recording
  - ~/src/cpp/inc/pub/Thread.h: Added start_completed synchronization Event
    - The Thread\::mutex and Thread\::tlss\::mutex types were changed from
RecursiveLatch to Latch. (Neither should have been Recursive.)
  - ~/src/cpp/lib/pub/Latch.cpp: Added diagnostic internal tracing
  - ~/src/cpp/lib/pub/Latch.h (and ~/src/cpp/lib/pub/Latch.cpp):
    - (Slightly) reduced try_lock() overhead
    - All Latch lock() methods now use the same try_lock() retry sequence
  - ~/src/cpp/lib/pub/Worker.h (and ~/src/cpp/lib/pub/Worker.cpp):
    - Added get_size() and set_size() methods.<br>
Using small set_size values led to the Thread.cpp bug discovery.
  - ~/src/cpp/lib/pub/Test/TimeDisp.cpp:
    - Added options to control the Item count, Task count, and WorkerPool
pool_size.
    - Added internal traces (activated at compile-time)
  - ~/src/cpp/lib/pub/Test/script/regression.d/test_time.sh: Added regression
tests for TimeDisp parameters that resulted in failure.
- Addendum: gitk code inspection: Fixed and added comments
  - ~/src/cpp/inc/pub/Thread.h: Use inline tlss construtor/destructor

### <a id="last-change">2026/01/22 maint/trunk</a>
- DEV library regression test failed on test virtual machine
  - (OS maintenance was done at the same time.)
  - The problem appeared to be a double free in std\::string<br>
A reboot and full library recompile fixed it.
    - Updated ~/bat/sys/.want-version to force full library recompiles.

### 2026/02/21 maint
- ~/src/cpp/inc/pub/Latch.h, ~/src/cpp/lib/pub/Latch.cpp
  - The XCL_latch's Thread ID is moved to the SHR_latch.
  - Uses identical lock retry logic for all Latch types
  - Added (conditional) XCL_latch\::upgrade and XCL_latch\::try_reserve
  - Removed (unused) NullLatch
- ~/src/cpp/inc/pub/Semaphore.h, ~/src/cpp/lib/pub/Semaphore.cpp
  - Implementation moved from Semaphore.h into Semaphore.cpp
- ~/src/cpp/inc/pub/System.h, ~/src/cpp/lib/pub/System.cpp [added]
  - Added System\::log function, writes message to ~/.local/log/syslog.out
  - Duplicates Hardware.h functions. (Hardware.h to be deprecated.)
- ~/src/cpp/inc/pub/Thread.h, ~/src/cpp/lib/pub/Thread.cpp
  - Added extensive commentary documentation
  - Added error handling for destruction of an un-detached or un-joined Thread
    - (This is always an application error and always recorded)
    - Added forced error tests to ~/src/cpp/lib/pub/Test/Test_thr.cpp
  - Added Semaphore control to limit the number of running Threads
- ~/src/cpp/inc/pub/Trace.h, ~/src/cpp/lib/pub/Trace.cpp
  - Trace\::trace now allows intermixed pointers, intptr_t, or const char* values
- ~/src/cpp/inc/pub/Worker.h, ~/src/cpp/lib/pub/Worker.cpp
  - All internal variables exposed (pool_size is R/W, all others are R/O.)
  - Worker Threads are started in detached mode.
- ~/src/cpp/inc/pub/Wrapper.h, ~/src/cpp/lib/pub/Wrapper.cpp
  - Now provides double value parmeter conversions.

- ~/src/cpp/lib/pub/Test/Quick.cpp
  - Added Latch.h new function tests, including forced error injection.
- ~/src/cpp/lib/pub/Test/TestMisc.cpp
  - Added Random.h tests (moved from ~/src/cpp/lib/pub/Random.cpp.) These are
relatively long-running tests that were disabled prior to this change.
  - Added System.h tests.
- ~/src/cpp/lib/pub/Test/Test_thr.cpp
  - Added forced error Thread destructor tests.
  - Modified Noisy and Quiet Thread tests to allow a large number of active
Threads.
- ~/src/cpp/lib/pub/Test/TimeDisp.cpp
  - Rearranged (and improved) output formatting
  - Added signal handling.
- ~/src/cpp/lib/pub/Test/script/regression.d/test_time.sh
  - Combines and writes output to test_time.out (for recording)

- ~/doc/Journal/Debugging.md, ~/doc/Journal/Journal.md
  - Documented the Thread start timing but
- ~/doc/cpp/Latch.md
  - Documented the XCL_latch interface changes and NullLatch removal
- ~/doc/cpp/pub_latch-NULL.md
  - (Removed)
- ~/doc/cpp/pub_latch-XCL.md
  - Documented the changed and new methods.
- ~/doc/cpp/REFERENCE.md, ~/doc/cpp/Thread.md, ~/doc/cpp/pub_thread.md
  - Documented Thread.h (Preliminary version, work needed)

### 2026/02/25 maint/trunk
- ~/src/cpp/lib/pub/Test/Test_bug.cpp
  - Added (optional) throwf and abortf tests
- ~/src/cpp/lib/pub/Debug.cpp
  - Updated methods throwf and abortf for consistency
- ~/src/cpp/lib/pub/Thread.cpp
  - Moved start_failure method to the only place where it was invoked
- ~/src/cpp/lib/pub/Worker.cpp ~/src/cpp/inc/pub/Worker.h
  - Added additional instrumentation
  - Now use Event rather than Semaphore for WorkerThread stop/start
- ~/src/cpp/lib/pub/Semaphore.cpp
  - Simplified reset method
  - Updated destructor while in use recovery
- ~/src/cpp/lib/pub/Test/Test_thr.cpp
  - More consistent formatting
  - Added BasicThread for controlled start
    - Prevent SelfDeletingThread use after delete

### 2026/03/03 maint/trunk
- ~/src/cpp/Test/Test_cv_NG.cpp v. ~/src/cpp/Test_cv_OK.cpp
  - Test: https://en.cppreference.com+condition_variable.html example code
- ~/src/cpp/inc/pub/Event
  - Added Event_yield. Event_yield.wait() yields until posted.
- ~/src/cpp/inc/pub/Latch.h
  - Removed _LOCK macro, using base class with spin method instead.
- ~/src/cpp/Test/Test_pthread.cpp, ~/src/cpp/Test/Test_pthread.h
  - New test designed for Cygwin Thread startup debugging analysis
  - Test: Event v. Event_yield timing test
- ~/src/cpp/lib/pub/Thread.cpp, ~/src/cpp/inc/pub/Thread.h
  - Uses Event_yield instead of Event, getting around a Cygwin problem
- ~/src/cpp/lib/pub/Worker.cpp
  - Uses both HCDM and USE_ITRACE (compile-time) when both are specified
- ~/src/cpp/lib/pub/System.cpp
  - Added static Worker and Reporter debugging to System::debug
- ~/src/cpp/lib/pub/Reporter.cpp
  - Modified reporting formatting.
- ~/src/cpp/lib/pub/Test/Quick.cpp
  - Tests System::debug changes
  - Updated for changes to Latch.h field name changes

### 2026/03/17 maint/trunk
- ~/src/cpp/Test/Test_mutex.cpp
  - Demonstration of Cygwin std::mutex bug
  - (This bug occurs running 'TimeDisp --size=0' after about seven hours.)
- ~/doc/Journal/Debugging.md
  - Description of Cygwin std::mutex bug
- ~/doc/cpp/Latch.md, ~/doc/cpp/pub_latch-*.md
  - Updated Latch documentation
- ~/src/cpp/lib/Worker.cpp
  - Now uses std::mutex rather than Event for locking
- ~/src/cpp/lib/pub/Test/TimeDisp.cpp
  - Added additional diagnostics
- ~/src/cpp/lib/dev/*.cpp
  - Defaulted internal trace off

### 2026/03/24 maint/trunk
- Created a new mutex type, pub::mutex, using it where possible
  - Didn't change Event.h or Semaphore.h (This would required changing the
condition_variable to condition_variable_any. Performance stress test
measurement found this would degrade performance by about 20 percent.)

### 2026/04/15 maint/trunk
- ~/doc/Journal/Debugging.md
  - Added documentation of Cygwin std::mutex fix.
- ~/src/java/Webapp/usr/fne/appled/UrlReader.java
  - Fixed deprecated URL(String) constructor

### 2026/04/23 maint
- DEV library regression test runs similarly to PUB's
  - ~/src/cpp/lib/dev/Listen.cpp uses VERBOSE Option to control whether the
Listener IP address is displayed.
  - ~/src/cpp/lib/dev/Test/T_Stream.hpp sets the VERBOSE option when --verbose
option is specified.
  - ~/src/cpp/lib/dev/Test/T_Stream.cpp obeys the --verbose option
  - ~/src/cpp/lib/dev/Test/script/regression.d/test_time.sh writes output to
test_time.out, the same as the pub library.
- Updated ~/src/cpp/Util/format.cpp
  - Disabled backspace removal logic (it's intent isn't clear)
  - Added sample test input file: ~/src/cpp/Util/format.txt
- Updated ~/src/cpp/Xample/Dispatch.cpp, simplifying it
- Added ~/src/cpp/Xample/pub_disp-lambda.cpp. It will be used in documentation
update.
- Removed some deleted copy constructors and assignment operators where there's
no reason for the restriction.
- Made ~/src/cpp/lib/pub/Console.cpp debugging traces more consistent.

### 2026/05/12 main/trunk
- ~/src/cpp/inc/pub/.
  - Separated Dispatch.h work and done interfaces
  - Moved Allocator.h, Suballocator.h, and Interface.h to experimental
- ~/src/cpp/lib/pub/Test/TestTime.cpp
  - Improved --display output sequencing
- Cleanup for issues found during documentation updates
  - ~/src/cpp/Xample/multi-threading.cpp
  - ~/src/cpp/inc/pub/Calendar.h, ~/src/cpp/lib/pub/Calendar.cpp
  - ~/src/cpp/inc/pub/Clock.h
  - ~/src/cpp/inc/pub/Dispatch.h
  - ~/src/cpp/lib/pub/Julian.cpp
  - ~/src/cpp/lib/pub/Test/TestTime.cpp
- Changed default editor in ~/bat/editgpg and ~/bat/viewgpg
- Cleaned up documentation
- Cleaned up ~/bat/f.nickdir (for consistency)
- Spelling check errors corrected (Many files)
- ~/src/cpp/Util/format.cpp rewritten mostly to handle backspace characters

### 2026/05/15 maint/trunk
- Fixes found during global recompile in Fedora 44, gcc version 16.1.1
  - Mostly variables that were only set
  - ~/src/cpp/Howto/Shared_ptr.cpp did not compile due to compiler bug.
Now compiles an alternate version if __GNUC__ == 16
    - See: https://gcc.gnu.org/pipermail/gcc-bugs/2025-May/914942.html

### 2026/05/21 maint/trunk
- Added ~/src/cpp/inc/pub/IO.h and ~/src/cpp/lib/pub/IO.cpp
  - Includes open, close, read, write and some utility functions
  - (Expected to be useful in rewrite of ~/src/cpp/Clone.)

### 2026/05/30 maint
- More changes expected to be useful in ~/src/cpp/Clone rewrite
- Updated Data.h to provide an easier way to override functions
  - ~/src/cpp/inc/pub/Data.h
    - Virtual destructor for pub::data::Path
    - New virtual method: pub::data::Path::new_file:
      - Override this method to create a derived pub::data::File object
  - ~/src/cpp/lib/pub/Data.cpp: Uses the new_file virtual method.
- Added a read into buffer {addr,size} method to the IodaReader object
  - ~/src/cpp/inc/pub/Ioda.h: Defines the read buffer method
  - ~/src/cpp/lib/pub/Ioda.cpp: Implements the read buffer method
  - ~/src/cpp/lib/pub/Test/TestIoda.cpp: Tests the read buffer method

### 2026/06/25 maint
- Coding changes allowing string to be used instead of std::string
  - IO.h: typedef std::string string; // Applies to all of namespace io
  - Data.h: All classes and structs use typedef std::string string;
    - Changed name of file name attribute from "name" to "file_name"
    - Changed name of path name attribute from "name" to "path_name"
- For attribute name changes in Data.h
  - Updated ~/src/cpp/lib/pub/Test/TestData.cpp
  - Updated ~/src/cpp/Edit/Xcb/Config.cpp
  - Updated ~/src/cpp/Edit/Xcb/Editor.cpp
  - Updated ~/src/cpp/Fileman/Fileman.cpp
  - Updated ~/src/cpp/Scanner/Scanner.cpp
  - Updated ~/src/cpp/lib/pub/Dictionary.cpp
- ~/src/cpp/inc/pub/Socket.h and ~/src/cpp/lib/pub/Socket.cpp
  - Defaulted flag parameter to 0 (where possible)
  - Added get_peer_name function
- ~/src/cpp/Scanner/Scanner.cpp
  - Added function to correct "//" column position. This currenty doesn't
handle enough situations to make it usable, so it's disabled.

### 2026/07/06 maint
- Open xcbedit and xtmedit problems
  - Opening multiple files on Linux creates duplicate independent editor files
  - Using F6 (repeat change) after using "v" to open a protected file causes
the file to appear changed. (The history/command background color changes)
- Created PUB library version of ~/src/cpp/Clone rdclient/rdserver
  - While tested, this is an ALPHA level release
  - Compatible with COM library version
    - COM library version moved from ~/src/cpp/Clone to ~/src/cpp/com-Clone
    - COM library version creates com-rdclient/com-rdserver executables
- Minor PUB library changes:
  - ~/src/cpp/inc/pub/Data.h: Added const attribute to function
  - ~/src/cpp/inc/pub/Socket.h: Removed get_addr_string function
    - Use get_host_addr().to_string() or get_peer_addr().to_string() instead

### 2026/07/08 maint
- Updated ~/src/cpp/Edit/Xcb and ~/src/cpp/Edit/Term
  - Fixed open problems
  - Added feature: File save does not save an unchanged file.
    - However: "save file-name" saves (the same) file even if unchanged.

### 2026/07/26 maint/trunk
- Updated ~/src/cpp/Clone
  - Rewritten to use PUB library (compatible with prior version)
    - Prior version: ~/src/cpp/com-Clone
  - Multiple commits to fix problems found during testing
  - New rdclient option: -K (keep) Doesn't update; displays required actions
- Updated ~/src/cpp/Scanner
  - New option: --format (Checks code comment alignment)
    - Not included with --all; Currently overly aggressive
- Updated ~/src/cpp/Edit/Xcb, ~/src/cpp/Edit/Term
  - Fixed coding errors exposed by later GCC version (Use of character strings
derived from temporary std::string objects)
  - Fixed annoyance problems regarding accessing last line of screen.
  - Protected files display "View" rather than "Edit" in title.
    - Fixed command sequence that allowed modification of proteced files.
- ~/src/cpp/lib/pub/Debug.cpp
  - Constructor initializes Debug::common if required

### 2026/09/04 maint/trunk
- Updated ~/src/cpp/Clone
  - Fixed problems found by Claude AI inspection
- Updated ~/src/cpp/Edit/Term, ~/src/cpp/Edit/Xcb
  - Fixed problems found by Claude AI inspection
    (Mostly in edge case screen size contraction)
- ~/src/cpp/lib/pub/Data.cpp
  - Method resolve did not update the internal name
- ~/src/cpp/lib/gui ~/src/cpp/inc/gui (found by Claude AI inspection)
  - Converted Buffer.h get_xy/put_xy to outline methods; Added range checking
  - Fixed Buffer.cpp resize method x/y mixup (method is now used)
  - Added locate_pixmap method result checking in Device.cpp
  - Window.cpp fixed method Pixmap::set_size inverted widgit/parent parameters
- ~/src/cpp/lib/gui/Test/TestBuff.cpp
  - Changed window size test to expose an error condition

### 2026/09/05 maint/trunk
PUB Library: Claude AI inspection report changes
- ~/doc/cpp/pub_correctness_review.md: Claude's inspection report.
- ~/doc/cpp/REFERENCE.md: Added link to Claude's inspection report.
- ~/src/cpp/lib/pub/Ioda.cpp: Changed memcpy to memmove for correctness.
- ~/src/cpp/lib/pub/Hardware.cpp: Fixed fallback version of getTSC method.
- ~/src/cpp/lib/pub/Test/Test_num.cpp: Fixed include for pub/Random.h.
- ~/doc/cpp/pub_correctness_review.md: Claude's inspection report

### 2026/12/17 maint/trunk
- ~/src/cpp/Clone: Removed transfer size "optimization"
  - Optimization didn't affect Cygwin, but significantly slowed Linux version
- ~/src/cpp/lib/pub/Socket.cpp: Use fprintf(stderr rather than debugf
- Miscellaneous small fixes and comment corrections
- Only use pub::mutex where lock obtained and released by different Threads
  - ~/src/cpp/inc/dev/Client.h
  - ~/src/cpp/inc/dev/Listen.h
  - ~/src/cpp/inc/dev/Server.h
  - ~/src/cpp/inc/dev/StreamSet.h
  - ~/src/cpp/inc/pub/Socket.h
  - ~/src/cpp/lib/dev/Client.cpp
  - ~/src/cpp/lib/dev/Listen.cpp
  - ~/src/cpp/lib/dev/Server.cpp
  - ~/src/cpp/lib/dev/StreamSet.cpp
  - ~/src/cpp/lib/dev/Test/T_Stream.cpp
  - ~/src/cpp/lib/dev/Test/T_Stream.hpp
  - ~/src/cpp/lib/pub/Console.cpp
  - ~/src/cpp/lib/pub/Socket.cpp
  - ~/src/cpp/lib/pub/Thread.cpp
  - ~/src/cpp/lib/pub/diag-shared_ptr.cpp
- ~/src/cpp/lib/pub/Parser.cpp: Logic updates
  - ~/src/cpp/inc/pub/Parser.h
  - ~/src/cpp/lib/pub/Test/Test_parser.cpp
  - ~/src/cpp/lib/pub/Test/script/inp/parser.inp: Added regression tests
  - ~/src/cpp/lib/pub/Test/script/out/parser.err: Added regression tests
  - ~/src/cpp/lib/pub/Test/script/out/parser.out: Added regression tests
- ~/src/cpp/lib/pub/Tokenizer.cpp: Logic update: Delimiters disable quotes
- ~/src/cpp/lib/pub/utility.cpp: Logic updates
  - ~/src/cpp/lib/pub/Test/Quick.cpp: Added regression tests
- ~/doc/cpp/: Documentation updates
  - ~/doc/cpp/Dictionary.md
  - ~/doc/cpp/Dispatch.md
  - ~/doc/cpp/List.md
  - ~/doc/cpp/Multi-threading.md
  - ~/doc/cpp/Must.md
  - ~/doc/cpp/Named.md
  - ~/doc/cpp/Parser.md
  - ~/doc/cpp/Properties.md
  - ~/doc/cpp/REFERENCE.md
  - ~/doc/cpp/Signals.md
  - ~/doc/cpp/Time-reference.md
  - ~/doc/cpp/Tokenizer.md
  - ~/doc/cpp/Utf.md
  - ~/doc/cpp/diag-shared_ptr.md
  - ~/doc/cpp/pub_disp-disp.md
  - ~/doc/cpp/pub_disp-item.md
  - ~/doc/cpp/pub_disp-task.md
  - ~/doc/cpp/pub_latch-XCL.md
  - ~/doc/cpp/pub_list-DHDL.md
  - ~/doc/cpp/pub_signals.md
  - ~/doc/cpp/utility.md

### <a id="last-change">2026/12/18 maint/trunk</a>
- ~/doc/cpp/Parser.md: Updated to reflect Parser.cpp changes
