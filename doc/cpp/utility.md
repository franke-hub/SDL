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
//       ~/doc/cpp/utility.md
//
// Purpose-
//       utility.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/utility.h>
## pub::utility

Namespace `pub::utility` provides a set of general-purpose utility
functions.

Usage notes:
- The numeric conversion functions report errors using `errno`, but never
reset it. To check for errors, set `errno= 0` before the conversion.
  - `EINVAL`: The input isn't a valid number.
  - `ERANGE`: The value doesn't fit in the result type.
- Conversions skip leading white space and stop at the first white space
character after the number.
A string beginning with "0x" or "0X" is converted as hexadecimal.

| Function | Purpose |
|----------|---------|
| [atoi, atol](#atoi) | Convert a string to a signed integer. |
| [atoui, atoul](#atoui) | Convert a string to an unsigned integer. |
| [atox](#atox) | Convert a hexadecimal string. |
| [clock](#clock) | Get the time, in nanoseconds since the epoch. |
| [demangle](#demangle) | Get a type's readable name. |
| [dump](#dump) | Write a hexadecimal storage dump. |
| [find_space](#find_space) | Find the next white space character. |
| [skip_space](#skip_space) | Skip white space characters. |
| [strcasecmp, strncasecmp](#strcasecmp) | Compare strings, ignoring case. |
| [to_string](#to_string) | Create a string using printf-style formatting. |
| [to_string(thread::id)](#to_string-id) | Get a std::thread::id's string representation. |
| [visify](#visify) | Make control characters visible. |
| [wildchar::strcmp, wildchar::strcasecmp](#wildchar) | Compare strings using wildcards. |
| [op_lt_istr](#op_lt_istr) | Case-insensitive string comparison function object. |
| [Debugging aids](#debugging) | data, unit, zero, nop, to_void. |

<!-- ===================================================================== -->
---
#### <a id="atoi">int pub::utility::atoi(const char* inp);</a>
#### long pub::utility::atol(const char* inp);

Return value: The converted value.

Converts a decimal string, which may begin with a '+' or '-' sign, or a
hexadecimal string. A hexadecimal value is used as a bit pattern, so
"0xFFFFFFFF" converts to -1 using atoi.

---
#### <a id="atoui">unsigned pub::utility::atoui(const char* inp);</a>
#### unsigned long pub::utility::atoul(const char* inp);

Return value: The converted value.

Converts a decimal string, which may begin with a '+' sign, or a
hexadecimal string.

---
#### <a id="atox">unsigned long pub::utility::atox(const char* inp);</a>

Return value: The converted value.

Converts a hexadecimal string. The "0x" prefix is optional.

---
#### <a id="clock">uint64_t pub::utility::clock();</a>

Return value: The current (UTC) time, in nanoseconds since the epoch.

---
#### <a id="demangle">std::string pub::utility::demangle(const std::type_info& info);</a>

Return value: The readable name of the type described by `info`.

For example, `demangle(typeid(*this))` returns the class name of the
current object.
The long std::string template expansion is shown as `std::string`.
If the name can't be demangled, `info.name()` is returned.

---
#### <a id="dump">void pub::utility::dump(FILE* file, const void* addrp, size_t size, const void* addrv);</a>
#### void pub::utility::dump(FILE* file, const void* addrp, size_t size);
#### void pub::utility::dump(const void* addrp, size_t size);

Writes a hexadecimal and character dump of the `size` bytes at `addrp`,
16 bytes per line.
Consecutive identical lines are written once, followed by a line giving
the range of duplicated addresses.

`addrv`, if specified, is the address displayed for `addrp`.
If `file` is omitted, the dump is written to both stdout and the debug
trace file.

---
#### <a id="find_space">char* pub::utility::find_space(const char* inp);</a>

Return value: The address of the first white space character in `inp`, or
of its terminating '\0'.

---
#### <a id="skip_space">char* pub::utility::skip_space(const char* inp);</a>

Return value: The address of the first character in `inp` that isn't white
space.

---
#### <a id="strcasecmp">int pub::utility::strcasecmp(const char* L, const char* R);</a>
#### int pub::utility::strncasecmp(const char* L, const char* R, size_t size);

Return value: A value <0, =0, or >0, as `L` is less than, equal to, or
greater than `R`.

Compares ASCII strings, ignoring case.
strncasecmp compares at most `size` characters.

---
#### <a id="to_string">std::string pub::utility::to_string(const char* fmt, ...);</a>
#### std::string pub::utility::to_stringv(const char* fmt, va_list args);

Return value: The string formatted from `fmt` and its arguments, as
printf would format it.

---
#### <a id="to_string-id">std::string pub::utility::to_string(const std::thread::id& id);</a>

Return value: The string representation of `id`, or "null_id" for a
default-constructed id.

---
#### <a id="visify">std::string pub::utility::visify(const std::string& inp);</a>
#### std::string pub::utility::visify(int C);

Return value: A copy of `inp` (or of the single character `C`) with control
characters made visible.

Characters with C++ escape sequences are shown that way. For example,
'\n' becomes the two characters `\n`, and a quote becomes `\"`.
Other characters outside the printable ASCII range are shown as `\0xHH`.

---
#### <a id="wildchar">int pub::utility::wildchar::strcmp(const char* L, const char* R);</a>
#### int pub::utility::wildchar::strcasecmp(const char* L, const char* R);

Return value: 0 if `R` matches the wildcard pattern `L`, non-zero
otherwise.

In `L`, `*` matches any sequence of characters (including none), and `?`
matches any single character.
wildchar::strcasecmp also ignores case.

---
#### <a id="op_lt_istr">struct pub::utility::op_lt_istr;</a>

A function object comparing std::strings using [strcasecmp](#strcasecmp).
For example, [Properties](./Properties.md) uses it to make property names
case insensitive.

---
#### <a id="debugging">Debugging aids</a>

- `extern volatile int data;` Available for any use.
- `extern volatile int unit;` By convention, always 1.
- `extern volatile int zero;` By convention, always 0.
- `int nop(void* v= nullptr);` Always returns 0. Passing a value to nop
keeps the compiler from optimizing it away.
- `const void* to_void(const void* v);` Always returns `v`. Use
`to_void(this) == nullptr` to check for a nullptr `this` without the
compiler assuming the comparison is false.

---
[Back](./REFERENCE.md)
