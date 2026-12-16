<!-- -------------------------------------------------------------------------
//
//       Copyright (c) 2022-2026 Frank Eskesen.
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
//       ~/doc/cpp/REFERENCE.md
//
// Purpose-
//       SDL Distribution reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
# Software Development Lab (SDL) C++ Library Reference Manual

Copyright (c) 2022-2026 Frank Eskesen.

This Reference Manual is free content, distributed under cc by-sa version 4.0
with attribution required.
(See accompanying file LICENSE.BY_SA-4.0 or the original contained
within https://creativecommons.org/licenses/by-sa/4.0/us/legalcode)

This reference manual describes SDL C++ interfaces provided by the
distribution.

### The COM Library

The COM (common) library uses namespace `com`.
It defines general-purpose utility objects.

While this library is still maintained, much of its functionality has been
moved to the PUB library.

The source code currently provides the only documentation.

This library is compile tested, but not regression tested. That is, the
library and test programs are compiled but not executed.

### The DEV Library

The DEV (development) library uses namespace `pub`.
It defines HTTP (HTTP/1 only) control utility objects.

When ready, this library will be moved to the PUB library.
It is currently experimental.
(Currently ~/src/cpp/inc/pub/http links to ~/src/cpp/inc/dev/.)

The source code currently provides the only documentation.
When ready, documentation will be added here.

This library is regression tested.

### The GUI Library

The GUI (Graphical User Interface) library uses namespace `gui`.
It defines GUI objects used by the XCB editor (~/src/cpp/Edit/Xcb/*,)
replacing the library now in ~/src/cpp/inc/.OBSOLETE/gui.

The source code currently provides the only documentation.

This library is compile tested, but not regression tested. That is, the
library and test programs are compiled but (usually) not executed.

### The OBJ Library

The OBJ (object) library uses namespace `obj`.
It defines automatic thread-safe storage management capabilities.

The source code currently provides the only documentation.

This library is compile tested, but not regression tested. That is, the
library and test programs are compiled but not executed.

### The PUB Library

The PUB (public) library uses namespace `pub`.
It defines general-purpose utilities.

While a smattering of Doxygen source documentation exists, it will be removed
after completing this documentation.

This library is regression tested for every trunk release.

This library has also been reviewed by the Claude AI for errors.
See [Claude Correctness Review](./pub_correctness_review.md) for details.

- [ASCII.h:](../../src/cpp/inc/pub/ASCII.h) A list of ASCII characters.
This is intended for use as a reference rather than an include file.
- Calender.h: Provides a Gregorian calender date, convertible to and
constructable from Clock or Julian.
- [Clock.h:](./Clock.md) An epoch-offset clock, represented as a double.
- [config.h:](./config.md) Provides a (minimal) set of user macros.
The SDL libraries avoid using macros, preferring `enum` where possible.
(Since there is no macro namespace, avoiding macros helps avoid name
collisions.)
- [Console.h:](./Console.md) Wrappers for console I/O functions.
- [Debug.h:](./Debug.md) Debugging tools
- diag-counter.h: A diagnostic instance counter.
- [diag-pristine.h:](./diag-pristine.md) A diagnostic tool for debugging
"wild store" problems.
- [diag-shared_ptr.h:](./diag-shared_ptr.md) A diagnostic tool for debugging
std\::shared_ptr and std\::weak_ptr usage problems.
- diag-stack.h: A stack usage diagnostic.
- [Dictionary.h:](./Dictionary.md) Provides a word list, useful for spelling
checks. (Implemented by expanding myspell or hunspell myspell dictionaries.)
- [Dispatch.h:](./Dispatch.md) Provides lock-free multi-threading control
mechanisms.
- [Event.h:](./Event.md) Provides wait/post event handling mechanisms.
- Exception.h: (to be removed?) Provides a base pub\::Exception.
- Fileman.h: Provides file handling utility functions.
- Hardware.h: Mechanisms for reading the link pointer, stack pointer, and
timestamp counter.
- http Subdirectory containing HTTP Client/Server includes.
(This is a work in progress, and currently only supports HTTP/1.)
- Interval.h: Provides an interval timer.
- Julian.h: An adjusted Julian day (represented as a double,) convertible to
and constructable from Clock.
- [Latch.h:](./Latch.md) Provides spin Latches, which can sometimes be less
overhead than a mutex.
  - [Latch:](./pub_latch-LATCH.md) Exclusive spin Latch
  - [Block_latch:](./pub_latch-BLOCK.md) Exclusive spin Latch, no thread affinity
  - [RecursiveLatch:](./pub_latch-RECURSIVE.md) Recursive spin Latch
  - [SHR_latch:](./pub_latch-SHR.md) Shared/exclusive Latch pair - shared mode
  - [XCL_latch:](./pub_latch-XCL.md) Shared/exclusive Latch pair - exclusive mode
- [List.h:](./List.md) Provides:
  - [AI_List:](./pub_list-AI.md) Atomic Insert list,
  - [DHDL_list:](./pub_list-DHDL.md) Doubly Headed Doubly Linked list,
  - [DHDL_sort:](./pub_list-SORT.md) Doubly Headed Doubly Linked list (sortable,)
  - [DHSL_list:](./pub_list-DHSL.md) Doubly Headed Singly Linked list,
  - [SHSL_list:](./pub_list-SHSL.md) Singly Headed Singly Linked list,
  - [List:](./pub_list-DHDL.md) An alias for DHDL_list, and
  - [Sort:](./pub_list-SORT.md) An alias for DHDL_sort.
- Lock.h: Provides a process-wide named lock.
- memory.h: Implements atomic_shared_ptr\<class T>, currently via boost.
- [Must.h:](./Must.md) Provides utility routines that throw std\::bad_alloc
instead of returning nullptr.
- mutex.h: Defines pub::mutex, replacing std::mutex
  - This mutex *guarantees* that it can be locked in one thread and unlocked
by another.
  - In Cygwin, std::mutex has a bug which causes the Windows handle count to
grow until it's unable to allocate another handle and throws an exception.
(This problem has been reported and will be fixed.)
    - pub::mutex does not have the bug.
- [Named.h:](./Named.md) Adds the capability for a class to have a name.
- Number.h: Number holds a numeric integer value of any (byte) length > 8.
- [Parser.h:](./Parser.md) Provides a simple parameter file parser.
- [Properties.h:](./Properties.md) Provides a name/value string pair mapping.
- Random.h: Provides a simple thread-safe random number generator.
- Reporter.h: Provides a generic mechanism for statistical event recording and
reporting. __TODO__ Event status checking.
- Select.h: Provides a socket polling controller and selector.
- [Semaphore.h:](./Semaphore.md) Provides a counting semaphore.
- [Signals.h:](./Signals.md) Provides a "signals and slots" mechanism.
- Socket.h: Provides socket interfaces.
- Statistic.h: Provides statistical measurement and display capability.
- System.h: Provides the System namespace used for system-wide utilities.
- TEST.H: (Note all caps name) Provides test case error checking tools.
- [Thread.h:](./Thread.md) Provides a thread representation.
- [Tokenizer.h:](./Tokenizer.md) A string tokenizer
- Trace.h: Provides circular trace table controls. When used in conjunction
with a memory-mapped file, handy for debugging multi-threading problems.
- [Utf.h:](./Utf.md) Provides UTF decoding and encoding functions.
- [utility.h:](./utility.md) A set of utility functions
- [Worker.h:](./Worker.md) Worker is an interface class that provides thread
scheduling via WorkerPool, a thread pool manager.
- Wrapper.h: A generic program wrapper with user lambda functions exits.

#### Library features

- [Multi-threading Management](./Multi-threading.md)
- [Time Management](./Time-reference.md)

---
[Back](../../README.md) | [Development detail](../index.md)
