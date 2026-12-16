<!-- -------------------------------------------------------------------------
//
//       Copyright (c) 2026 Frank Eskesen.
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
//       ~/doc/cpp/Must.md
//
// Purpose-
//       Must.h reference manual
//
// Last change date-
//       2026/10/07
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Must.h>
## pub::must

Namespace `pub::must` provides storage functions that never return
nullptr. Instead, if storage isn't available, they write a message to
stderr and throw std::bad_alloc.

| Function | Purpose |
|----------|---------|
| [free](#free) | Release storage, allowing nullptr. |
| [malloc](#malloc) | Allocate storage. |
| [strdup](#strdup) | Duplicate a string. |

<!-- ===================================================================== -->
---
#### <a id="free">void pub::must::free(void* addr);</a>

Releases storage allocated by [malloc](#malloc) or [strdup](#strdup).
`addr` may be nullptr, in which case no action is taken.

---
#### <a id="malloc">void* pub::must::malloc(size_t size);</a>

Return value: The allocated storage, never nullptr.

Allocates `size` bytes of storage.
If the storage isn't available, a message is written to stderr and
std::bad_alloc is thrown.

---
#### <a id="strdup">char* pub::must::strdup(const char* source);</a>

Return value: A copy of `source`, never nullptr.

Duplicates the `source` string, which must not be nullptr.
Release the copy using [free](#free).
If the storage isn't available, a message is written to stderr and
std::bad_alloc is thrown.

---
[Back](./REFERENCE.md)
