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
//       ~/doc/cpp/Dictionary.md
//
// Purpose-
//       Dictionary.h reference manual
//
// Last change date-
//       2026/10/09
//
-------------------------------------------------------------------------- -->
###### Defined in header <pub/Dictionary.h>
## pub::Dictionary

A Dictionary is a sorted list of words, loaded from hunspell (or myspell)
dictionary files.

When constructed, a Dictionary loads:
1. The installed system en_US dictionary, using its affix rules to add
the prefixed and suffixed forms of each word.
The first of these that's installed is used, so a large dictionary is
preferred:
   - /usr/share/hunspell/en_US-large.dic
   - /usr/share/myspell/en_US-large.dic
   - /usr/share/hunspell/en_US.dic
   - /usr/share/myspell/en_US.dic
2. Every ".dic" file in `$HOME/Library/Spelling` and
`$HOME/.local/lib/Spelling`, if either directory exists.
(If either one is a file instead, that file is loaded.)
3. The optional user dictionary files specified in the constructor.

Usage notes:
- **If no system dictionary is installed, the constructor writes an error
message and exits the program.**
- Only words consisting entirely of lower case ASCII letters ('a' through
'z') are loaded. Other words are ignored.
- After construction, the word list is sorted and contains no duplicates.
- Dictionary objects have no application-visible attributes.

| Method | Purpose |
|--------|---------|
| [constructor](#constructor) | Create the Dictionary, loading its words. |
| [destructor](#destructor) | Delete the Dictionary. |
| [begin](#begin) | Get an iterator for the first Word. |
| [end](#end) | Get the end iterator. |
| [debug](#debug) | Display debugging information. |
| [insert](#insert) | Add a word. |

<!-- ===================================================================== -->
---
#### <a id="constructor">pub::Dictionary::Dictionary(const char* user_dict[]= nullptr);</a>

Creates the Dictionary, loading its words as described above.

`user_dict`, if specified, is a nullptr-terminated array of dictionary
file names. A missing file is reported with a warning message and
otherwise ignored.

---
#### <a id="destructor">pub::Dictionary::~Dictionary();</a>

Deletes the Dictionary and all of its Words.

---
#### <a id="begin">Iterator pub::Dictionary::begin();</a>

Return value: An iterator for the first Word, in sorted order.

The iterator refers to a `pub::Dictionary::Word`, whose
`std::string word` field contains the word.

---
#### <a id="end">Iterator pub::Dictionary::end();</a>

Return value: The end iterator.

---
#### <a id="debug">void pub::Dictionary::debug(const char* info= "");</a>

Displays debugging information, including the first and last words.
`info` is an optional caller-supplied identifying string included in the
display.

---
#### <a id="insert">void pub::Dictionary::insert(std::string word, const char* affix= nullptr);</a>

Adds `word` to the end of the word list.

A word inserted after construction is not sorted into place, and is only
checked for duplication against the last few words in the list.
The `affix` parameter is used internally; applications should omit it.

<!-- ===================================================================== -->
#### Example

```cpp
#include <cstdio>
#include <string>
#include <pub/Dictionary.h>

int main() {
   pub::Dictionary dict;            // (Exits if hunspell isn't installed)

   size_t count= 0;
   for(auto it= dict.begin(); it != dict.end(); ++it) {
     if( it->word.substr(0, 5) == "spell" )
       printf("%s\n", it->word.c_str());
     ++count;
   }
   printf("%zu words\n", count);
}
```

---
[Back](./REFERENCE.md)
