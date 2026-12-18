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
//       ~/doc/cpp/Tokenizer.md
//
// Purpose-
//       Tokenizer.h reference manual
//
// Last change date-
//       2026/11/06
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Tokenizer.h>
## pub::Tokenizer

A Tokenizer divides a string into tokens.
The tokens are accessed using a Tokenizer::Iterator.

Tokens are separated in one of two ways:
- **White space (the default):** Tokens are separated by white space.
A token beginning with a quote character (`'` or `"`) extends to the
matching closing quote, so it can contain white space. The quotes are
not part of the token.
- **Delimiter characters:** Tokens are separated by one or more of the
characters in a delimiter string. Quotes have no special meaning: a quote
character is part of the token.
(An empty delimiter string is the same as no delimiter string: white space
separates tokens, and quotes are handled.)

Usage notes:
- The Tokenizer keeps its own copy of the input string.
Its Iterators refer to that copy, so they become invalid when the
Tokenizer is [reset](#reset) or deleted.
- Leading and trailing separators produce no empty tokens.

<!-- ===================================================================== -->
| Method | Purpose |
|--------|---------|
| [constructor](#constructor) | Create the Tokenizer. |
| [begin](#begin) | Get an Iterator for the first token. |
| [end](#end) | Get the end Iterator. |
| [reset](#reset) | Replace the input string. |

| Iterator method | Purpose |
|--------|---------|
| [operator()](#Iterator-op) | Get the current token. |
| [operator++](#Iterator-next) | Advance to the next token. |
| [operator==, operator!=](#Iterator-compare) | Compare Iterators. |
| [next](#Iterator-next) | Advance to the next token. |
| [remainder](#Iterator-remainder) | Get the remaining input. |
| [set_quote](#Iterator-set_quote) | Enable or disable quote handling. |

<!-- ===================================================================== -->
---
#### <a id="constructor">pub::Tokenizer::Tokenizer(const string& input);</a>
#### pub::Tokenizer::Tokenizer(const string& input, const string& delim);

Creates a Tokenizer for (a copy of) the `input` string.
If `delim` is specified, its characters separate tokens.
Otherwise, white space separates tokens.

---
#### <a id="begin">Iterator pub::Tokenizer::begin();</a>

Return value: An Iterator for the first token.

---
#### <a id="end">Iterator pub::Tokenizer::end();</a>

Return value: The end Iterator.

---
#### <a id="reset">void pub::Tokenizer::reset(const string& input);</a>

Replaces the input string with (a copy of) `input`.
Existing Iterators become invalid.

<!-- ===================================================================== -->
## <a id="Iterator">pub::Tokenizer::Iterator</a>

---
#### <a id="Iterator-op">string pub::Tokenizer::Iterator::operator()();</a>

Return value: The current token. A quoted token is returned without its
quotes.

---
#### <a id="Iterator-next">Iterator& pub::Tokenizer::Iterator::next();</a>
#### Iterator& pub::Tokenizer::Iterator::operator++();
#### Iterator pub::Tokenizer::Iterator::operator++(int);

Advances to the next token.
After the last token, the Iterator compares equal to [end](#end).

---
#### <a id="Iterator-compare">bool pub::Tokenizer::Iterator::operator==(const Iterator& that);</a>
#### bool pub::Tokenizer::Iterator::operator!=(const Iterator& that);

Return value: TRUE iff the Iterators are (or are not) equal.

Iterators are equal when their [remainders](#Iterator-remainder) are
equal. Use these operators to compare an Iterator with [end](#end).

---
#### <a id="Iterator-remainder">const char* pub::Tokenizer::Iterator::remainder() const;</a>

Return value: The remaining input, beginning with the current token.

---
#### <a id="Iterator-set_quote">void pub::Tokenizer::Iterator::set_quote(bool quote);</a>

Enables or disables quote handling for subsequent tokens.

<!-- ===================================================================== -->
#### Example

```cpp
#include <cstdio>
#include <pub/Tokenizer.h>

int main() {
   pub::Tokenizer words("copy 'my file' backup");
   for(auto it= words.begin(); it != words.end(); ++it)
     printf("[%s]\n", it().c_str()); // [copy] [my file] [backup]

   pub::Tokenizer fields("a,b,,c", ",");
   for(auto it= fields.begin(); it != fields.end(); ++it)
     printf("<%s>\n", it().c_str()); // <a> <b> <c>
}
```

---
[Back](./REFERENCE.md)
